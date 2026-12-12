#include <3ds.h>
#include <CTRPluginFramework.hpp>

namespace CTRPluginFramework
{
    void PatchProcess(FwkSettings &settings) {}
    void OnProcessExit(void) {}

    static void HelloEntry(MenuEntry *entry)
    {
        OSD::Notify("Hello ACNL!");
    }

    int main(void)
    {
        PluginMenu *menu = new PluginMenu("ACNL Plugin", 0, 1, 0, "minimal build test");
        menu->SynchronizeWithFrame(true);
        *menu += new MenuEntry("Hello", nullptr, HelloEntry, "test");
        menu->Run();
        delete menu;
        return 0;
    }
}
