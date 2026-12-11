// Package entry point for deki-imu.
#include "DekiIMUPackage.h"
#include <deki/interop/Plugin.h>
#include <deki/LogSystem.h>

extern void DekiIMURegisterComponents();
extern int DekiIMUGetAutoComponentCount();
extern const Deki::ComponentMeta* DekiIMUGetAutoComponentMeta(int index);

namespace DekiImu
{

#ifdef DEKI_EDITOR

static bool s_IMURegistered = false;

// The exports below are C symbols at global scope; the package's own
// registration helpers and statics live in its namespace.
using namespace DekiImu;

extern "C"
{
    DEKI_IMU_API int DekiIMUEnsureRegistered()
    {
        if (s_IMURegistered)
        {
            return ::DekiIMUGetAutoComponentCount();
        }
        s_IMURegistered = true;
        ::DekiIMURegisterComponents();
        return ::DekiIMUGetAutoComponentCount();
    }

    DEKI_PLUGIN_API const char* DekiPluginGetName()
    {
        return "Deki IMU Package";
    }
    DEKI_PLUGIN_API const char* DekiPluginGetVersion()
    {
#ifdef DEKI_PACKAGE_VERSION
        return DEKI_PACKAGE_VERSION;
#else
        return "0.0.0-dev";
#endif
    }
    DEKI_PLUGIN_API int DekiPluginInit()
    {
        return 0;
    }
    DEKI_PLUGIN_API void DekiPluginShutdown()
    {
        s_IMURegistered = false;
    }
    DEKI_PLUGIN_API int DekiPluginGetComponentCount()
    {
        return ::DekiIMUGetAutoComponentCount();
    }
    DEKI_PLUGIN_API const Deki::ComponentMeta* DekiPluginGetComponentMeta(int index)
    {
        return ::DekiIMUGetAutoComponentMeta(index);
    }
    DEKI_PLUGIN_API void DekiPluginRegisterComponents()
    {
        DekiIMUEnsureRegistered();
    }

}  // extern "C"

#endif  // DEKI_EDITOR
}  // namespace DekiImu
