#!/usr/bin/env python3
"""Validate a generated capability report JSON document without third-party packages."""
import json
import pathlib
import sys

path = pathlib.Path(sys.argv[1])
with path.open("r", encoding="utf-8") as stream:
    report = json.load(stream)
assert report["schema_version"] == 1
assert report["metadata"]["backend"] == "Vulkan"
assert "instance" in report and "devices" in report and "selection" in report
smoke = report["presentation_swapchain_smoke"]
assert smoke["status"] in {"not_requested", "created_and_destroyed", "capability_limited", "failed"}
if smoke["status"] == "created_and_destroyed":
    assert all(smoke[key] is not None for key in ("width", "height", "image_count", "image_format", "color_space", "present_mode"))
    assert smoke["error"] is None
else:
    assert all(smoke[key] is None for key in ("width", "height", "image_count", "image_format", "color_space", "present_mode"))
if report["surface"]["available"]:
    assert smoke["status"] != "not_requested", "surface available but no swapchain smoke result recorded"
else:
    assert smoke["status"] == "not_requested", "headless report must not claim a swapchain smoke test"
if smoke["status"] in {"failed", "capability_limited"}:
    assert smoke["error"], "non-success swapchain smoke status requires an explanation"
for device in report["devices"]:
    assert "queue_families" in device
    assert "formats" in device
    assert "memory" in device
    assert "features" in device
    for feature in device["features"]:
        assert feature["support_level"] in {"supported", "conditional", "unsupported"}
        assert feature["supported"] == (feature["support_level"] == "supported"), (
            f"feature {feature['name']} has inconsistent support level"
        )
        assert not feature["enabled"] or feature["supported"], (
            f"feature {feature['name']} is enabled but not supported"
        )
print(f"Validated capability report JSON: {path} ({len(report['devices'])} device records)")
