# Kirikiri SDL3 for Nintendo Switch

**Switch 上第一个、也是目前唯一支持 Vulkan 原生渲染的 KiriKiri（吉里吉里）模拟器。**

基于 [krkrsdl3](https://github.com/wamsoft/krkrsdl3) 的构建系统与运行环境，为 Nintendo Switch
新增了 **NVK（Mesa Vulkan）原生渲染后端**、**内置游戏选择器**、**手柄虚拟鼠标**与**渲染后端设置页**，
全部打包在**一个 NRO** 里，不依赖任何额外的启动器程序。

| 项目 | 内容 |
| --- | --- |
| 作者 | **pdapanda** |
| 版本 | **1.0.0** |
| 目标平台 | Nintendo Switch（Atmosphère / 大气层，Homebrew NRO） |
| 已验证机型 | Nintendo Switch 实机（Tegra X1+，NVK + NAK，Mesa 26.3.1） |
| 渲染后端 | **vulkan（NVK）** / opengl（EGL/GLES） / software（CPU 软渲染） |

---

## 特性（Switch 专属）

- **Vulkan 原生渲染**：直接对 libnx 默认 NWindow 创建 `VK_NN_vi_surface`，走 Mesa 的 NVK 驱动
  （loaderless `libvulkan.a`，含 NAK 着色器编译器），不经过 SDL 的视频层，也不依赖 EGL。
  **这是 Switch 上第一个跑通的 KiriKiri Vulkan 渲染路径。**
- **内置游戏选择器**：从 hbmenu 直接启动 NRO 就进入文件浏览器，按 `A` 选游戏，**不需要第二个启动器 NRO**。
- **渲染后端设置页**：选择器右上角的**齿轮**（或按 `-`）进入设置，可切换 `auto / vulkan / opengl / software`，
  并开关 **FPS 显示**；改动立即写入 `sdmc:/krkrsdl3.ini`，下次启动继续生效。齿轮支持触屏点按。
- **界面语言跟随主机**：读取系统语言设置（`set` 服务），主机为中文（简体/繁体/港台）时选择器显示中文，
  其他语言统一显示英文；不需要手动切换。
- **手柄虚拟鼠标**：左摇杆控制光标（15% 径向死区），右摇杆上下滚轮，`A` / `B` 当作左右键，
  光标资产采用 32×32 的 `default.cur`；触摸屏幕会立即隐藏光标，之后需要一次明显推杆才会重新出现。
- **独立呈现线程**：逻辑线程与呈现/光标推进分离，逻辑卡顿时光标仍按 60Hz 走；摇杆采样与光标积分同线程，
  不会再出现"松手后光标自己滑一段"的残值现象。
- **分辨率自适应**：便携模式 1280×720，TV 模式 1920×1080，选择器按当前运行模式取原生分辨率并缩放布局。

## 支持的平台

上游工程支持 windows / linux / android / WebAssembly / HarmonyOS / macOS / iOS。
本仓库在此基础上开启并验证了 **Nintendo Switch** 目标，其余平台的构建方式保持上游不变。

## Switch 构建

需要 [devkitPro](https://devkitpro.org/)（devkitA64 + libnx + switch-cmake + switch-sdl3 等包）。

```bash
# 1) 安装 devkitPro 的 Switch 开发包（已安装可跳过）
#    dkp-pacman -S switch-dev switch-cmake switch-sdl3 switch-sdl3-ttf

# 2) 配置
cmake -S . -B build-nx-vk \
  -DCMAKE_TOOLCHAIN_FILE=/opt/devkitpro/cmake/Switch.cmake \
  -DCMAKE_BUILD_TYPE=Release \
  -DNINTENDO_SWITCH=ON \
  -DUSE_RENDER_GL=ON \
  -DUSE_RENDER_VK=ON

# 3) 编译
cmake --build build-nx-vk -j"$(nproc)"
```

产物：`build-nx-vk/krkrsdl3.nro`（RomFS 内打包 `DroidSansFallback.ttf`、`default.cur`、`icon_nx.jpg`）。

> `USE_RENDER_GL` 必须和 `USE_RENDER_VK` 同时开启：FPS 叠加层在没有 GL 后端时缺少宏保护会编译失败，
> 同时 GL 也是 Vulkan 不可用时的回退路径。

### 调试推送

```bash
nxlink -s build-nx-vk/krkrsdl3.nro --args "sdmc:/kirikiri/<游戏目录>/data.xp3 -render=vulkan"
```

带参数启动会**跳过**选择器直接进游戏，适合开发时反复调试。

## 使用方式

1. 把 `krkrsdl3.nro` 放到 `sdmc:/switch/`，游戏目录放到 `sdmc:/kirikiri/`（放在别处也能在选择器里浏览到）。
2. 从 hbmenu 启动 NRO → 进入选择器。
3. 选择器操作：

   | 按键 | 作用 |
   | --- | --- |
   | 摇杆 / D-pad | 移动光标 |
   | `A` | 打开目录 / 启动选中的 `data.xp3`、`startup.tjs`、`*.xp3` |
   | `Y` | 直接把高亮目录作为游戏目录运行 |
   | `B` | 返回上级（在根目录则退出） |
   | `X` | 刷新当前目录 |
   | `L` / `R` | 翻页 |
   | `-` | **打开设置页（也可直接点右上角齿轮）** |
   | `+` | 退出 |

4. 设置页：`上` / `下` 选择设置项，`右` / `A` 切换取值（渲染后端逐档循环，FPS 为开关），`左` 反向切换；
   触屏点某一行即刻切换，点右上角齿轮返回列表。改动立即写盘。

## 配置文件

`sdmc:/krkrsdl3.ini`（选择器自动维护，也可手工编辑）：

```ini
# krkrsdl3 - 内置选择器写出的配置
# renderer: auto / vulkan / opengl / software
renderer=vulkan
fps=1
last_target=sdmc:/kirikiri/<游戏目录>/data.xp3
```

- `renderer`：渲染后端。`auto` 表示跟随默认（Switch 上优先 vulkan）。
- `fps`：是否显示左上角帧率（`1` / `0`）。游戏内按 `Y` 仍可临时开关，但不会写回这里。
- `last_target`：上次运行的目标，仅用于下次进入选择器时预先高亮。

> 旧版通过 `sdmc:/krkrsdl3_target.txt` 传路径的通道**已废弃**，代码不再读取，可以删除。

命令行显式给出的 `-render=...` 优先级高于 ini，方便临时对比不同后端。

## 为什么是 Vulkan

Switch 上 SDL3 的视频驱动既没有 Vulkan surface 实现，也没有动态链接器：

- `SDL_Vulkan_LoadLibrary(nullptr)` 必然失败（libnx 没有 dlopen）；
- `SDL_Vulkan_CreateSurface` 拿不到 Switch 的 surface；
- 而 EGL/GL 路径跑 KiriKiri 的 2D 合成明显偏慢。

因此这个分支改成：**Vulkan 完全绕开 SDL**，直接 `nwindowGetDefault()` + `vkCreateViSurfaceNN`，
驱动由静态链接的 `libvulkan.a`（NVK + NAK）提供。关键约束是：一旦 SDL/EGL 在默认 NWindow 上
注册过显示缓冲，`nwindowSetDimensions` 就会失败、swapchain 直接返回 `-3`，所以游戏路径**不建 SDL 窗口**；
内置选择器用 SDL/EGL 画完之后，会显式 `nwindowReleaseBuffers()` 把缓冲还给 nwindow，再交给 Vulkan。

## 目录结构说明

```
📁android/    # 安卓工程文件夹
📁ohos/       # 鸿蒙工程文件夹
📁emscripten/ # wasm依赖外壳
📁cmake/        # cmake编译示例
├── 📄 cmake_console.txt # tjs2编译脚本
├── 📄 cmake_main.txt    # 全量编译脚本
📁cpp/        # 主要代码文件夹
📁Res/   # 程序资源文件
📁script # 各平台的程序构建脚本
📁vcpkg/ # 自定义vcpkg依赖
📄.clang-format # 格式化代码风格定义文件
📄CMakeLists.txt/CMakePresets.json # CMake配置文件
📄vcpkg.json/vcpkg-configuration.json # vcpkg配置文件
```

## 外部环境依赖

- cmake/ninja:跨平台构建工具
- vcpkg:包管理工具
- LLVM-MinGW/Visual Studio 2022:windows构建工具链
- Android SDK/Android NDK:安卓构建工具链
- Emscripten SDK:WebAssembly构建工具链
- DevEco Studio:鸿蒙开发工具
- Xcode/Apple Command Line Tools:macOS 构建可用 CLT；iOS 需要完整 Xcode/iOS SDK。
- devkitPro（devkitA64 + libnx）:Nintendo Switch 构建工具链

## 致谢

- **pdapanda** —— Switch 平台 Vulkan 后端、内置选择器、虚拟鼠标与独立呈现线程（本分支作者）
- [krkrsdl3](https://github.com/wamsoft/krkrsdl3) 上游工程与 KiriKiri 兼容层
- Mesa 的 **NVK / NAK**（Tegra 上的开源 Vulkan 驱动与着色器编译器）
- **libnx**、**devkitPro**、**SDL3 / SDL3_ttf**

## 补充说明

系统越复杂问题就越难以排除，所以非必要时请保持当前的构建系统。
