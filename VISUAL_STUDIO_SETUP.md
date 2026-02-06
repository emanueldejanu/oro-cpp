# Visual Studio 2026 Project Setup Guide

This guide walks you through creating the OroCpp Visual Studio project manually.

## Step 1: Create New Project

1. **Open Visual Studio 2026**
2. **File → New → Project**
3. Search for **"Windows Desktop Application"** (C++)
4. Click **Next**

### Project Configuration
- **Project name**: `OroCpp`
- **Location**: `C:\Work\Playground\oro-wpf\cpp-port`
- **Solution name**: `OroCpp`
- ✅ **Place solution and project in the same directory**
- Click **Create**

Visual Studio will generate a basic Windows application template.

---

## Step 2: Delete Template Files

Visual Studio creates some template files we don't need. Delete these:

1. In Solution Explorer, delete:
   - `framework.h`
   - `targetver.h`
   - `Resource.h` (we'll create our own)
   - `OroCpp.cpp` (we have WinMain.cpp instead)
   - `OroCpp.h`
   - `OroCpp.ico` (we'll copy from WPF project)
   - `small.ico`
   - `OroCpp.rc` (we'll create our own Resources.rc)

2. Keep:
   - The solution file (`.sln`)
   - The project file (`.vcxproj`)

---

## Step 3: Add Existing Files to Project

### Add Source Files

In Solution Explorer, right-click on **OroCpp** project:

1. **Add → Existing Item**
2. Navigate to the cpp-port/OroCpp directory
3. Select all files we created:

**Main/**
- WinMain.cpp
- Application.h
- Application.cpp
- OroCpp.manifest
- appsettings.template.json

**Windows/**
- MainWindow.h

**Settings/**
- AppSettings.h
- SettingsManager.h
- SettingsManager.cpp

**Core/**
- CornerType.h

**Root:**
- Common.h

4. Click **Add**

### Organize Files in Solution Explorer

Right-click on project → **Add → New Filter** to create folders:
- Main
- Windows
- Controls
- Rendering
- Geometry
- Settings
- Core
- Utils

Then drag the files into their appropriate folders.

---

## Step 4: Configure Project Properties

### Open Project Properties
Right-click **OroCpp** project → **Properties**

**IMPORTANT**: Set configuration to **"All Configurations"** and Platform to **"All Platforms"** at the top.

### General
- **C++ Language Standard**: `ISO C++20 Standard (/std:c++20)`
- **Character Set**: `Use Unicode Character Set`

### C/C++ → General
- **Additional Include Directories**: Add:
  ```
  $(ProjectDir)..\ThirdParty
  ```

### C/C++ → Preprocessor
- **Preprocessor Definitions**: Make sure these are present:
  ```
  WIN32_LEAN_AND_MEAN
  NOMINMAX
  UNICODE
  _UNICODE
  ```

### C/C++ → Precompiled Headers
- **Precompiled Header**: `Not Using Precompiled Headers`

### Linker → System
- **SubSystem**: `Windows (/SUBSYSTEM:WINDOWS)`

### Linker → Input
- **Additional Dependencies**: Add these (separated by semicolons):
  ```
  gdiplus.lib
  comctl32.lib
  shlwapi.lib
  ```

### Linker → Manifest File
- **Embed Manifest**: `Yes`
- **Additional Manifest Files**: Add:
  ```
  $(ProjectDir)Main\OroCpp.manifest
  ```

### Linker → Advanced
- **Entry Point**: `wWinMainCRTStartup`

---

## Step 5: Copy Application Icon

Copy the icon from the WPF project:

```bash
# In WSL or Git Bash
cp sources/OroWpf/app.ico cpp-port/OroCpp/Main/app.ico
```

Or manually:
1. Navigate to `oro-wpf\sources\OroWpf\`
2. Copy `app.ico`
3. Paste into `oro-wpf\cpp-port\OroCpp\Main\`

---

## Step 6: Download nlohmann/json Library

1. Go to: https://github.com/nlohmann/json/releases/latest
2. Download `json.hpp` (single header file)
3. Place it in: `cpp-port\ThirdParty\nlohmann\json.hpp`

**Alternative**: Direct download link (check for latest version):
```
https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp
```

---

## Step 7: Build Configuration

### For Debug Configuration:
- **Configuration Properties → C/C++ → Optimization**: `Disabled (/Od)`
- **Configuration Properties → C/C++ → Code Generation → Runtime Library**: `Multi-threaded Debug DLL (/MDd)`

### For Release Configuration:
- **Configuration Properties → C/C++ → Optimization**: `Maximize Speed (/O2)`
- **Configuration Properties → C/C++ → Code Generation → Runtime Library**: `Multi-threaded DLL (/MD)`
- **Configuration Properties → Linker → Optimization → Link Time Code Generation**: `Use Link Time Code Generation (/LTCG)`

---

## Step 8: Test Build

1. Select **Debug** configuration and **x64** platform
2. **Build → Build Solution** (or press `Ctrl+Shift+B`)
3. Check for errors in the Output window

### Expected Build Result:
The project won't fully compile yet because we haven't implemented all the classes (MainWindow.cpp, ClockRenderer, etc.). You'll see linker errors like:

```
unresolved external symbol "public: __cdecl OroCpp::MainWindow::MainWindow"
```

**This is normal!** We've only created the foundation. The remaining classes will be implemented in subsequent tasks.

---

## Step 9: Verify Project Structure

Your Solution Explorer should look like this:

```
OroCpp (Solution)
└── OroCpp (Project)
    ├── Main
    │   ├── WinMain.cpp
    │   ├── Application.h
    │   ├── Application.cpp
    │   ├── OroCpp.manifest
    │   ├── appsettings.template.json
    │   └── app.ico
    ├── Windows
    │   └── MainWindow.h
    ├── Settings
    │   ├── AppSettings.h
    │   ├── SettingsManager.h
    │   └── SettingsManager.cpp
    ├── Core
    │   └── CornerType.h
    ├── Common.h
    └── (Other folders empty for now)
```

---

## Troubleshooting

### Error: "Cannot open include file: 'nlohmann/json.hpp'"
**Solution**: Make sure you downloaded `json.hpp` and placed it in `ThirdParty\nlohmann\json.hpp`

### Error: "unresolved external symbol" for MainWindow
**Solution**: This is expected. MainWindow.cpp hasn't been created yet. This will be implemented in Task #4.

### Error: "SUBSYSTEM:CONSOLE is not compatible"
**Solution**: In Linker → System, change SubSystem to `Windows (/SUBSYSTEM:WINDOWS)`

### Warning: "conversion from 'size_t' to 'int', possible loss of data"
**Solution**: Acceptable for now, or add explicit casts. We'll fix these in the polish phase.

---

## Next Steps

After completing this setup:

1. ✅ Task #1: Create Visual Studio 2026 C++ solution structure (DONE)
2. 🔄 Task #2: Download and integrate nlohmann/json library (DONE in Step 6)
3. ✅ Task #3: Implement WinMain.cpp with GDI+ initialization (DONE)
4. ⏭️ **Task #4**: Create MainWindow class with layered window support (NEXT)

The application won't run yet, but the foundation is in place!

---

## Quick Reference: Required Libraries

| Library | Link Command | Purpose |
|---------|--------------|---------|
| gdiplus.lib | Automatic via #pragma | GDI+ graphics |
| comctl32.lib | Automatic via #pragma | Common controls |
| shlwapi.lib | Automatic via #pragma | Path utilities |

Note: We're using `#pragma comment(lib, "...")` in Common.h, so you may not need to manually add to linker settings.

---

## Platform Notes

### Windows 10/11 Support
The manifest file enables compatibility with Windows 10 and Windows 11.

### DPI Awareness
Per-Monitor V2 DPI awareness is enabled in the manifest for proper scaling on high-DPI displays.

### 32-bit vs 64-bit
The project supports both x86 (Win32) and x64 platforms. Recommended: **x64** for modern systems.

---

That's it! You now have a properly configured Visual Studio 2026 project ready for development.
