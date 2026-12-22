#pragma once

// Backend-neutral RHI public entry point. This header intentionally includes
// no SDL, Vulkan, OpenGL, GLES, WebGPU or browser SDK headers.
#include "mengine/rendering/backend.hpp"
#include "mengine/rendering/capabilities.hpp"
#include "mengine/rendering/device.hpp"
#include "mengine/rendering/error.hpp"
#include "mengine/rendering/execution.hpp"
#include "mengine/rendering/extensions.hpp"
#include "mengine/rendering/pipeline.hpp"
#include "mengine/rendering/presentation.hpp"
#include "mengine/rendering/render_pass.hpp"
#include "mengine/rendering/resource.hpp"
