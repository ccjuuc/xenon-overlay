# Chromium Patches for Xenon Overlay

This document describes the modifications needed to integrate xenon_overlay into Chromium.

## 1. chrome/browser/chrome_browser_main.cc

### Add includes (after other includes, around line 200+):
```cpp
// Xenon Overlay
#include "xenon_overlay/buildflags/buildflags.h"
#if BUILDFLAG(ENABLE_XENON_SERVICE)
#include "xenon_overlay/chrome/browser/xenon_browser_main_extra_parts.h"
#endif
```

### Add initialization (before `return main_parts;` in `CreateBrowserMainParts()`):
```cpp
#if BUILDFLAG(ENABLE_XENON_SERVICE)
  main_parts->AddParts(std::make_unique<XenonBrowserMainExtraParts>());
#endif
```

## 2. chrome/browser/BUILD.gn

### Add dependency (in the main `deps` list):
```gn
if (enable_xenon_service) {
  deps += [ "//xenon_overlay/chrome/browser" ]
}
```

### Add import at the top:
```gn
import("//xenon_overlay/buildflags/features.gni")
```

## 3. services/BUILD.gn (optional, for sandbox configuration)

If using the sandboxed service:
```gn
if (enable_xenon_service) {
  deps += [ "//xenon_overlay/services" ]
}
```

## 4. Build flags setup

Ensure `xenon_overlay/buildflags/features.gni` is properly set:
```gn
declare_args() {
  enable_xenon_service = true
}
```

## How to Apply

1. Copy `xenon_overlay/` to `chromium/src/`
2. Apply the modifications above to the respective files
3. Run `gn gen out/Debug_64` to regenerate build files
4. Build: `autoninja -C out/Debug_64 chrome`

## Verification

After building, launch Chrome. The Xenon service will start automatically and show a test dialog.
