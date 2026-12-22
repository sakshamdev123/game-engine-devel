#include <mengine/engine.hpp>
#include <mengine/rendering/rhi.hpp>

#include <iostream>

int main() {
    static_assert(mengine::rendering::BackendId::Vulkan != mengine::rendering::BackendId::WebGL2);
    mengine::EngineHost engine;
    const auto initialized = engine.initialize({"installed static consumer", false, 320, 200, false});
    if (!initialized) {
        std::cerr << initialized.error().message << '\n';
        return 1;
    }
    engine.shutdown();
    std::cout << mengine::version_string() << " | "
              << mengine::rendering::backend_name(mengine::rendering::BackendId::Vulkan) << '\n';
    return 0;
}
