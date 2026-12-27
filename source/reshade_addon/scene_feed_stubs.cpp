// The live feed needs the proxy to create or replace the game's swapchain.
// Report it as inactive. Camera-only motion uses the game's own Streamline
// tags and the ReShade presentation queue, so it remains in the core.
#include "game_inputs/game_inputs.h"
#include "scene_feed/census_d3d12.h"
#include "scene_feed/discovery.h"
#include "scene_feed/live.h"
#include "scene_feed/live_d3d12.h"
#include "scene_feed/live_opti.h"
#include "scene_feed/seat_dlssg.h"
#include "scene_feed/vulkan_game_inputs.h"

namespace scene_feed::live
{
const live_policy::Settings& Config() noexcept
{
    static const live_policy::Settings settings{ .enabled = false };
    return settings;
}
Status Snapshot() noexcept { return {}; }
bool WantsDynamic() noexcept { return false; }
void SetDynamicGoal(const dynamic_size::Goal&) noexcept {}
void SetGpuLoad(double) noexcept {}
bool OptiUpscaleOnly() noexcept { return false; }
bool opti::Route() noexcept { return false; }
void OptiPluginReady() noexcept {}
void AnswerModelOverride() noexcept {}
void BeforeNgxD3D11Init() noexcept {}
void OnDeviceD3D12(IUnknown*) noexcept {}
void OnAdapterEnumerated() noexcept {}
}

namespace scene_feed::live12
{
// No feed hook owns the queue, so DLSS 5 follows submissions itself.
bool ShareSubmit(void*, SubmitFn, SubmitFn*) noexcept { return false; }
}

namespace scene_feed::seat_dlssg
{
Status Snapshot() noexcept { return {}; }
}

namespace scene_feed::live_opti
{
void* GetProc(void*, const char*) noexcept { return nullptr; }
void NoteRegistered() noexcept {}
}

namespace scene_feed::discovery
{
void WatchForGraphics() noexcept {}
bool RequestReport() noexcept { return false; }
Card Snapshot() noexcept { return {}; }
std::string StatusJson() { return {}; }
}

namespace scene_feed::census12
{
void OnDevice(IUnknown*) noexcept {}
}

namespace scene_feed::vulkan_inputs
{
void OnDlssEvaluate(void*, const NVSDK_NGX_Parameter*) noexcept {}
}

namespace game_inputs
{
void OnDlssEvaluate11(ID3D11DeviceContext*, const NVSDK_NGX_Parameter*) noexcept {}
}
