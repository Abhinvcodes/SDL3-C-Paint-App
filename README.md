# Custom Paint App

A lightweight, hardware-accelerated desktop painting application built with C and **SDL3**. Designed from the ground up to be cross-platform, self-contained, and highly optimized for Linux desktop systems.

## 🚀 Features & Architecture

- **Minimalist Footprint:** Leverages native OS windowing frameworks (Wayland/X11) via SDL3, with all non-essential features (audio, camera, joysticks, haptics) aggressively stripped away to minimize runtime overhead and external dependencies.
- **Hardware Accelerated:** Built-in support for modern render targets including OpenGL, OpenGLES, and Vulkan.
- **Self-Contained Dependency Pipeline:** Integrates the upstream SDL3 codebase directly via Git Submodules, decoupling local builds from global package configurations.
- Designed around SDL3’s modern event-driven lifecycle API, utilizing Inversion of Control (IoC) patterns to separate event handling from frame rendering.
---

## 🛠️ Project Structure

```text
├── .gitmodules           # Tracks remote references for vendored dependencies
├── .gitignore            # Keeps build assets and caches out of source control
├── CMakeLists.txt        # Universal build system blueprint
├── hello.c               # Application entry point and graphics loop
└── vendored/             
    └── SDL/              # Git Submodule pinning the exact SDL3 code target
```

---

## 📦 Prerequisites (Linux)

Because the project leverages your desktop environment's underlying display libraries, essential graphics headers are required to compile SDL3 from source. 

### Arch Linux / EndeavourOS
Run the following command to ensure all required core components are present (already pre-installed on standard desktop installations):

```bash
sudo pacman -S --needed base-devel cmake ninja wayland libx11 libxcursor libxext libxfixes libxi libxrandr libxrender libxss libxkbcommon
```

---

## 🚀 Setup & Installation

### Cloning the Repository
Since this repository tracks dependencies via Git Submodules, cloning requires the recursive flag to ensure the pinned codebase is downloaded:

```bash
git clone --recursive <your-repo-url>
```

If you have already cloned the repository and notice the `vendored/SDL` folder is empty, pull the corresponding submodule components manually using:

```bash
git submodule update --init --recursive
```

### Compiling & Building
The project utilizes modern CMake configurations. Run the configuration step followed by the build target generation from the project root:

```bash
# Configure the build system into the /build folder
cmake -B build

# Compile the target executable
cmake --build build
```

---

## 🏃 Running the Application

### Command Line
You can execute the successfully compiled binary directly from the root workspace without changing directories:

```bash
./build/bin/hello
```

### Visual Studio Code
If you are developing inside VS Code with the **CMake Tools** extension:
1. Press `F7` to trigger a project compilation block.
2. Press `Shift + F5` (or click the **▶️ Run** button in the bottom status tray) to automatically execute the compiled application context.