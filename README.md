# Custom Paint App

A high-performance, bare-metal desktop paint engine written in pure **ISO C99** and **SDL3**. This architecture bypasses standard high-level graphics framework abstractions to implement a localized CPU-side raster frame buffer, custom memory-managed data structures, and optimized mathematical stroke interpolation algorithms.

---

## Core Architecture & Engineering Highlights

### 1. Polymorphic Subsystems via Simulated VTables
To enforce strict data hiding and object-oriented design paradigms within a procedural language footprint, the application utilizes an interface contract model mimicking a **Virtual Method Table (VTable)**.
* **Encapsulation:** Concrete tool definitions (e.g., `BrushTool`) maintain unique execution signatures hidden behind opaque `void* data` payloads inside a generic `struct Tool` definition.
* **Scalability:** The central orchestration event loop acts blindly upon abstract tool interfaces, ensuring $O(1)$ extensibility when integrating novel canvas manipulation behaviors without modifying core runtime switch blocks.

### 2. High-Throughput CPU-GPU Streaming Texture Pipeline
Pixels are rasterized directly onto a flat, linear `uint32_t` array representing a 32-bit `0xRRGGBBAA` software frame buffer held in host system RAM.
* **DMA Upload Topology:** During the frame iteration phase, this CPU-bound matrix is pumped directly across the PCIe bus into GPU VRAM utilizing an optimized streaming access model (`SDL_TEXTUREACCESS_STREAMING`). 
* **Blit Compositing:** The hardware renderer leverages the underlying native driver API (**Vulkan / OpenGL / Direct3D**) to map this frame buffer onto a polygon viewport surface, taking advantage of parallel hardware texture units to handle final compositing and screen scaling at native monitor refresh rates.

### 3. Bounded-Shift LIFO History Stacks (Undo/Redo Engine)
State tracking and recovery features are governed by dual custom, fixed-capacity **Last-In, First-Out (LIFO) stacks** featuring bounded boundary-shifting array logic.
* **Deep Copy Serialization:** To prevent spatial reference bugs or dangling pointer cross-contamination, the engine triggers explicit heap allocations via `malloc` and performs block-level serialization via `memcpy` during discrete input transactions.
* **Deterministic Memory Management:** When history capacity boundaries are hit, the oldest historical frame pointer at index `0` is explicitly dropped via `free()`. Active slots are shifted programmatically down, enforcing a strict cap on maximum heap consumption and guaranteeing an amortized $O(1)$ pointer rotation profile.

### 4. Integer-Only Coordinate Line Interpolation
To mitigate operating system pointer-polling latency and hardware tracking gaps during rapid cursor gestures, the brush pipeline incorporates **Bresenham’s Line Algorithm**.
* **Fixed-Point Approximation:** By tracking directional error accumulates (`error += dy`), the algorithm evaluates next-neighbor grid locations across consecutive frames using exclusively bitwise operations and integer addition/subtraction. This completely eliminates expensive floating-point division ($y = mx + b$), preserving CPU cache locality.

---

## Project Directory Tree

```text
├── .gitmodules           # References for tracking vendored dependencies via upstream hashes
├── CMakeLists.txt        # Cross-platform build automation blueprint and compilation targets
├── include/              # Modular interface header boundaries
│   ├── app.h             # Core application state layout and lifecycle declarations
│   ├── canvas.h          # CPU frame buffer structural contracts
│   ├── history.h         # Double-LIFO state machine stack signatures
│   └── tool.h            # Polymorphic virtual method table function interface
└── src/                  # Isolated compilation implementations
    ├── main.c            # Platform entry hook and execution bootstrap
    ├── app.c             # Accelerated event loop routing and resource coordination
    ├── canvas.c          # Local linear pixel buffer routines
    ├── history.c         # Manual deep-copy heap management routines
    └── tool.c            # Concrete Bresenham brush implementations
```
## Prerequisites (Linux)

Because the project leverages your desktop environment's underlying display libraries, essential graphics headers are required to compile SDL3 from source. 

### Arch Linux / EndeavourOS
Run the following command to ensure all required core components are present (already pre-installed on standard desktop installations):

```bash
sudo pacman -S --needed base-devel cmake ninja wayland libx11 libxcursor libxext libxfixes libxi libxrandr libxrender libxss libxkbcommon
```

---

## Setup & Installation

### Cloning the Repository
Since this repository tracks dependencies via Git Submodules, cloning requires the recursive flag to ensure the pinned codebase is downloaded:

```bash
git clone --recursive https://github.com/Abhinvcodes/SDL3-C-Paint-App.git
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

## Running the Application

### Command Line
You can execute the successfully compiled binary directly from the root workspace without changing directories:

```bash
./build/bin/hello
```

### Visual Studio Code
If you are developing inside VS Code with the **CMake Tools** extension:
1. Press `F7` to trigger a project compilation block.
2. Press `Shift + F5` (or click the **▶️ Run** button in the bottom status tray) to automatically execute the compiled application context.
