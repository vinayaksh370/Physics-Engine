# Physics Engine

A real-time physics simulator I'm building from scratch in C++, using nvrhi and Donut on top of Vulkan. The plan is to get a basic physics simulation running first, then later add some ray-tracing stuff.
This is mainly a learning project cause I wanted to try nvrhi.

## Stack
- C++20
- Vulkan (via nvrhi)
- Donut (handles windowing, device setup, camera, UI)
- HLSL shaders

## Structure
- `core/donut` — the Donut framework, included as a submodule
- `app/` — my actual project code and shaders
- `media/` — assets
