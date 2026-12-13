# AqueCore 引擎路线图

> 版本：v0.7
> 更新：2026-12-13
> 当前阶段：R2a 已完成，准备进入 R2b（项目文件与资源 GUID）
> 目标：通用 2D 引擎 + 内置编辑器；视觉小说是第一个完整 vertical slice

## 摘要

- **产品**：通用 2D 引擎 + 内置编辑器；VN 是第一个完整模块/模板，不是引擎的全部。
- **路线**：R0 平台 → R1 2D/文本 → R2 场景/序列化 → R3 编辑器 → R4 Play/Undo → R5 VN → R6 构建 → R7 通用化。
- **当前**：R0、R1.1a、R1.1b、R1.2a、R1.2b、R2a 完成；下一步是 R2b（项目文件与资源 GUID）。
- **完成线**：不改 C++，在编辑器里做完并发布一部 30 分钟 VN。
- **原则**：用 SampleVN 驱动开发，v1.0 之前不做 3D、跨平台、自研 archetype ECS。

## 1. 产品定位

AqueCore 不是视觉小说专用运行时，也不是 Ren'Py 式的“外部脚本 + 播放器”。

它要成为：

- 一个**通用的 2D 游戏引擎**；
- **自带编辑器**，场景、资源、组件、属性、Play 都在引擎内完成；
- **视觉小说是第一个完整模块和模板**，用来验证引擎是否真的好用；
- 项目以数据形式保存，**编辑器与运行时共享同一套格式**。

最终使用方式：

```text
打开 AqueEditor
  → 新建项目
  → 导入背景/立绘/音频
  → 在场景里拖放、调属性
  → 编辑对话和分支
  → 点 Play 预览
  → Build 出独立游戏
```

### 不是什么

- 不是只服务一部作品的 VN 专用运行时；
- 不是“写 JSON/脚本再丢给播放器”的工具链；
- 不是 Unity/Unreal 的完整替代品；
- 不是 3D 引擎（至少 v1.0 之前不是）。

### v1.0 完成线

> 不改一行 C++，只使用编辑器、资源和配置，就能制作并发布一部 30 分钟的视觉小说；支持标题画面、对话、选项、存读档、音频、设置和独立打包。

达到这条线，引擎的第一个目标就完成了。之后是通用化和工具链的长期迭代。

## 2. 设计原则

1. **引擎是产品，编辑器是一等公民。**
   编辑器不是附属工具，它决定“制作 VN 是否轻松”。

2. **数据驱动，作者不碰 C++。**
   场景、角色、对话、UI 主题、设置都应该是数据。

3. **通用性来自模块边界，不来自提前预测所有需求。**
   核心保持通用；VN 是模块/模板；不要为假想的游戏类型设计抽象。

4. **用 SampleVN 驱动开发。**
   每个阶段都用一个小型参考项目验证，避免做出用不上的功能。

5. **先做 2D、Windows、OpenGL。**
   3D、跨平台、多渲染后端在 v1.0 之前都不考虑。

6. **小公共 API，隐藏图形 API。**
   游戏/编辑器代码不应该直接碰 OpenGL。

7. **格式从第一版就带版本号。**
   项目文件、场景、存档、脚本格式都要能迁移。

8. **容错优先。**
   缺资源、坏脚本、坏存档应该报错并提示，而不是崩溃。

9. **可测试。**
   场景序列化、对话解析、条件求值、存档应该能脱离窗口做单元测试。

## 3. 当前状态

### 已具备

| 模块 | 状态 |
| --- | --- |
| 平台层 | GLFW 窗口、OpenGL 上下文、输入、事件、Layer/LayerStack |
| 基础设施 | spdlog 日志、ImGui 集成、CMake 构建、submodule 依赖 |
| 渲染基础 | Shader、VertexBuffer、IndexBuffer、VertexArray、基础绘制 |
| 2D 渲染 | Renderer2D、正交相机、透视相机、Sprite、draw call / quad 统计 |
| 资源与画面 | Timestep、Texture2D + stb_image、AssetManager 缓存、1920×1080 虚拟分辨率 + letterbox |
| 文本 | FreeType、OFL 字体子集、UTF-8 解码、Font/FontAtlas、DrawString、MeasureText |
| 排版 | TextLayout、中文自动换行、标点避头尾、多行、对话框、文本批处理 |
| 场景 | EnTT 纯 ECS、Transform/SpriteRenderer/Camera/Text 组件、父子层级、SceneRenderer |
| 序列化 | SceneSerializer、版本化 JSON、相对资源路径、场景保存/加载 |
| 示例 | Sandbox 用 ECS 场景重建背景 + 立绘 + 对话框，支持保存/加载 |

### 主要缺口

| 缺口 | 影响 |
| --- | --- |
| 没有富文本/VN 剧本 | 没有颜色标签、注音、选项和剧本运行时 |
| 没有音频 | 没有 BGM / 音效 / 语音 |
| 没有资源热重载 / GUID | 改资源要重启，编辑器无法稳定引用资源 |
| 没有项目文件和资源 GUID | 场景引用仍是相对路径，编辑器跨资源移动还不稳定 |
| 没有编辑器 | 无法“在引擎里面制作” |
| 没有 VN 模块 | 没有对话、分支、存档 |
| 没有打包流程 | 无法发布独立游戏 |

## 4. 能力阶梯

| 阶段 | 目标 | 验收标准 |
| --- | --- | --- |
| **R0** | 平台层 | 开窗、输入、事件、日志、构建（已完成） |
| **R1** | 2D Runtime | 纹理、Sprite、正交/透视相机、虚拟分辨率；基础文本 |
| **R2** | 场景与序列化 | 实体/组件、场景 JSON、项目文件、资源 GUID |
| **R3** | 编辑器外壳 | 视口、层级、属性面板、资源浏览器、选中/拖拽 |
| **R4** | Play / Undo / 项目 | Play-in-Editor、撤销重做、新建/打开项目 |
| **R5** | VN 模块 | 对话编辑、角色/背景、选项、存档、音频、设置 |
| **R6** | 构建发布 | 独立 Player、资源打包、一键 Build |
| **R7** | 通用化 | 动画、UI 系统、预制体、本地化、插件、脚本扩展 |

当前位置：**R0、R1.1a、R1.1b、R1.2a、R1.2b、R2a 完成，R2b 未开始**。

## 5. 阶段详情

### R0：平台层（已完成）

交付：

- CMake + submodule 构建；
- GLFW 窗口和 OpenGL 上下文；
- 事件系统、Layer/LayerStack；
- 键盘/鼠标输入；
- spdlog 日志；
- ImGui 集成；
- Shader / Buffer / VertexArray 基础渲染；
- Sandbox 三角形示例。

验收：Debug/Release 都能构建，Sandbox 能开窗运行。

### R1：2D Runtime

建议拆成多个子阶段，避免一次做太大。

#### R1.1a 纹理管线（已完成）

交付：

- `Timestep`，`Layer::OnUpdate(Timestep)`；
- `Texture2D`，使用 `stb_image` 加载 PNG/JPG；
- Shader uniform 接口（`SetInt` / `SetFloat4`）；
- 加载失败时返回 1×1 品红占位纹理并记录错误；
- Sandbox 全屏绘制 `assets/checker.png`；
- CMake 构建后复制 `assets/` 到 exe 目录，VS 调试工作目录指向 exe 目录。

验收：

- Debug/Release 都能构建；
- 运行 Sandbox 能看到棋盘格纹理；
- 控制台输出纹理尺寸；
- 缺失图片时显示品红占位并记录错误。

注意：

- 本阶段是 NDC 全屏 quad，不处理缩放和定位；
- 不做批处理，VN 的绘制量很小。

#### R1.1b 2D 渲染器（已完成）

交付：

- 引入 GLM（submodule，tag 1.0.1）作为数学库；
- 正交相机 `OrthographicCamera`；
- 透视相机 `PerspectiveCamera`（3D 投影能力，VN 默认使用正交相机）；
- 统一 `Camera` 基类，`Renderer2D::BeginScene(const Camera&)` 同时支持两种相机；
- `Renderer2D`：`DrawQuad(position, size, color, texture, uv)`、alpha blending；
- 虚拟分辨率（建议 1920×1080）+ letterbox；
- 基础 `Sprite`：位置、大小、颜色、纹理、UV；
- `AssetManager`：统一 `assets/` 根路径、缓存、缺失资源占位。

验收：

- 窗口任意缩放，画面不变形，非 16:9 时出现黑边；
- 显示“背景 + 两个立绘”，alpha 正常；
- 可以在正交相机和透视相机之间切换；
- Debug / Release 都构建通过。

#### R1.2a 字体与单行文本（已完成）

交付：

- 引入 FreeType（submodule，tag `VER-2-13-3`）；
- `Font` / `FontAtlas`：加载 TTF/OTF，动态光栅化字形；
- UTF-8 解码，非法序列替换为 U+FFFD；
- `Renderer2D::DrawString` / `MeasureText`；
- `Texture2D::SetSubData`，按字形增量更新图集；
- 示例使用 Noto Sans SC 的 OFL 子集（`assets/fonts`），附带许可证；
- 在 Sandbox 中绘制英文和中文。

验收：

- 中英文文字方向正确、无缺字；
- 可调整文字缩放和颜色；
- Debug / Release 都构建通过。

注意：

- R1.2a 阶段为逐字绘制，R1.2b 已改为文本批处理；
- 单行文本已在 R1.2b 扩展为多行排版；
- 逐字显示、自动播放等表现层效果属于用户/游戏层，引擎只负责文本布局和完整文本绘制；
- 示例字体是子集，正式项目需替换完整中文字体。

#### R1.2b 文本排版（已完成）

交付：

- `TextLayout`：中文自动换行、标点避头尾、多行文本、行高控制；
- `Renderer2D::DrawTextLayout`：按布局绘制完整文本；
- 对话框 UI 基础（名字、正文、继续指示）；
- 文本批处理：所有字形合并到一个动态 VBO，一次 draw call 提交；
- 新增 `VertexBuffer::SetData`、`RendererAPI::DrawIndexed(count)` 等底层支持。

验收：

- 中英文混排正确换行，标点不全角出现在行首；
- 点击/空格可切换下一句；
- 文本绘制 draw call 明显少于逐字绘制；
- Debug / Release 都构建通过。

注意：

- 逐字显示/自动播放属于用户层逻辑，不在引擎 API 中；
- 本轮只提供布局、完整文本绘制和对话框示例。

### R2：场景与序列化

#### R2a：ECS 与场景序列化（已完成）

交付：

- 引入 EnTT，Entity/Registry/View 纯 ECS；
- `TransformComponent`、`SpriteRendererComponent`、`CameraComponent`、`TextComponent`；
- `TagComponent`、`HierarchyComponent`；
- 父子层级、循环检测、世界变换；
- `SceneRenderer`：主相机、SortingOrder、Sprite/Text 绘制；
- `SceneSerializer`：版本化 JSON、保存/加载、相对资源路径；
- Sandbox 改为 ECS 场景，支持保存/加载。

验收：

- 保存场景后重新加载，实体、组件、层级、文本、纹理和字体一致；
- 父实体变换能影响子实体；
- 场景文件可手改；
- Debug / Release 都构建通过。

#### R2b：项目文件与资源数据库（下一步）

交付：

- 项目文件（`project.json`）；
- 资源数据库：GUID、路径、类型、依赖、导入设置；
- 场景引用资源使用 GUID，而不是相对路径；
- 资源移动/重命名后的引用稳定性。

验收：

- 在资源管理器里移动/重命名图片，场景引用不断；
- 项目可以打开/关闭并恢复起始场景；
- 场景文件可以手改并用校验器报错。

### R3：编辑器外壳

交付：

- 停靠式布局（ImGui Docking）；
- 菜单栏、工具栏、状态栏；
- Scene Viewport：相机画面、网格、选中框、拖拽；
- Hierarchy：实体列表、父子关系、显示/隐藏；
- Inspector：Transform、Sprite、Text 等组件的属性编辑；
- Asset Browser：目录树、缩略图、拖入场景；
- 创建/删除实体，添加/删除组件；
- 选中同步（Hierarchy ↔ Viewport ↔ Inspector）。

验收：

- 新建场景，拖入背景和立绘，调位置和层级；
- 保存后重新打开，布局一致；
- 编辑器代码不进入 `AquePlayer`。

### R4：Play / Undo / 项目

交付：

- Play-in-Editor：用运行时跑当前场景；
- Play 前快照、Stop 后恢复，运行时不污染编辑状态；
- Undo/Redo 命令栈（创建/删除、Transform、属性修改）；
- 新建项目、打开项目、最近项目；
- 项目设置：名称、分辨率、起始场景、图标。

验收：

- Play/Stop 后场景完全恢复；
- 连续撤销/重做 20 步不崩；
- 关闭编辑器再打开项目，内容完整。

### R5：VN 模块

交付：

- 对话数据模型：说话人、文本、表情、语音、下一句；
- 对话编辑器：时间轴或节点列表（先简单列表，后节点图）；
- 角色配置：立绘、表情、位置、默认缩放；
- 背景配置与切换；
- 选项、变量、条件、跳转；
- 对话 UI：名字、正文、点击/空格推进、自动/跳过、回想；
- 存读档：多槽位、自动存档、版本化；
- 音频：BGM、音效、语音、淡入淡出、音量设置；
- 设置：音量、文字速度、全屏/窗口、语言。

验收：

- 10 分钟剧情完全在编辑器内完成；
- 包含至少一次选择分支；
- 中途存档、退出、读档继续；
- BGM、音效、语音正常。

### R6：构建与发布

交付：

- `AquePlayer`：独立运行时，只链接核心 + VN 模块；
- 资源打包/压缩；
- 一键 Build：选择项目 → 输出目录/exe；
- 图标、版本号、窗口标题；
- 可选安装包（Inno Setup / CPack）；
- 新项目模板。

验收：

- 新建项目 0 行 C++；
- Build 出的 exe 在没有编辑器和源码的目录能运行；
- 打包后资源路径正确。

### R7：通用化

交付（按实际需要挑，不要求全做）：

- 动画系统：帧动画、补间、时间轴；
- UI 系统：布局、按钮、图片、文本、主题；
- 预制体/场景实例化；
- 场景切换与转场；
- 本地化：文本外置、CSV/JSON 导入、字体回退；
- 插件/模块机制；
- 脚本扩展（Lua/C#/可视化脚本，按需求评估）；
- 性能与资源打包优化。

验收：

- 第二个小型 2D demo 能复用核心，而不需要改渲染器；
- 如果做第二个 demo 时发现大量 VN 专用代码，说明模块边界需要调整。

## 6. 编辑器 MVP

不要一开始做完整编辑器。第一个可用版本只覆盖这条链路：

> 新建项目 → 导入背景/立绘 → 在场景里拖放 → 属性面板调位置 → 添加一段对话 → 点 Play 预览 → 保存项目 → Build 出 exe。

### 必须有

- 菜单/工具栏；
- Hierarchy；
- Scene Viewport；
- Inspector；
- Asset Browser；
- Console/状态栏；
- Play / Stop；
- 保存/加载；
- Undo/Redo。

### 暂不做

- 节点图/时间轴编辑器（R5 先用列表）；
- 粒子、材质、光照编辑器；
- 可视化脚本；
- 插件市场；
- 多窗口/多用户协作；
- 3D 视口。

## 7. 架构建议

### 7.1 模块划分

```text
AqueCore/       运行时核心：平台、渲染、音频、资源、场景、UI、序列化
AqueEditor/     编辑器：视口、层级、属性面板、资源浏览器、Play、Undo
AquePlayer/     独立运行时：加载项目、打包后运行
AqueVN/         VN 模块：对话、角色、分支、存档（内建模块，边界清晰）
SampleVN/       参考项目 / 集成测试，不是产品
template/       新项目模板
docs/           文档
```

现在不必立刻拆成多个静态库，可以先在 `AqueCore` 内分目录、分命名空间；等 R2/R3 的 API 稳定后再拆。

### 7.2 项目格式（草案）

```text
MyVN/
  project.json          # 名称、分辨率、起始场景、图标、UI 主题
  scenes/
    start.scene.json
  scripts/
    chapter01.vns
  assets/
    backgrounds/
    characters/
      alice/
        base.png
        smile.png
    audio/
      bgm/
      se/
      voice/
    fonts/
  settings/
    ui.json
```

所有文件带 `version` 字段，方便后续迁移。

### 7.3 场景模型

R2a 采用 EnTT 纯 ECS：

```cpp
Entity = entt::entity;
Scene = entt::registry + 实体列表;

scene.AddComponent<TransformComponent>(entity, ...);
scene.AddComponent<SpriteRendererComponent>(entity, ...);

auto view = scene.GetRegistry().view<TransformComponent, SpriteRendererComponent>();
for (Entity entity : view) { ... }
```

第一版组件：

- `TransformComponent`：局部位置、旋转、缩放；
- `SpriteRendererComponent`：纹理、尺寸、颜色、平铺、排序；
- `CameraComponent`：正交/透视、正交尺寸、FOV、裁剪面、主相机；
- `TextComponent`：字体、文本、颜色、缩放、最大宽度、行距；
- `TagComponent`：实体名称；
- `HierarchyComponent`：父/子关系；
- `DialogueComponent`：脚本入口（R5）。

组件是 plain data，不继承 `Component` 基类；序列化由 `SceneSerializer` 按类型处理。新增组件时需要同步更新序列化器。

### 7.4 资源数据库

- 每个资源有稳定 GUID；
- 场景/预制体引用 GUID；
- 路径只用于显示和导入；
- 资源移动/重命名时更新数据库，不断引用；
- 记录依赖关系，支持热重载和打包。

### 7.5 Editor 与 Runtime

- 共享：场景、组件、资源、序列化、渲染、音频。
- 分离：编辑器面板、Undo、Gizmo、资源导入 UI。
- `AquePlayer` 不链接编辑器代码。
- Play-in-Editor 使用同一套运行时，Play 前快照、Stop 后恢复。

### 7.6 Undo/Redo

- 命令模式：每个可撤销操作是一个 Command；
- Transform 拖拽需要合并成一次操作；
- 先覆盖创建/删除、属性修改、Transform，场景结构操作后补。

### 7.7 UI 技术

- 编辑器 UI：ImGui（已集成，开发效率高）；
- 游戏 UI：自绘（Renderer2D + 文本 + 输入），方便样式、动画和 VN 对话框；
- 不要用 ImGui 做最终游戏 UI。

### 7.8 脚本与逻辑

- 第一版：C++ 组件 + 数据驱动；
- VN 对话不需要脚本语言；
- Lua/C#/可视化脚本等，等有明确需求再评估；
- 不要在命令集稳定前设计自定义 DSL/编译器。

## 8. SampleVN 的定位

SampleVN 不是要发布的游戏，而是引擎的**集成测试**。

它需要覆盖：

- 标题画面；
- 背景切换；
- 立绘显示/隐藏/表情；
- 中文对白、换行；
- 选项和分支；
- BGM/音效/语音；
- 存读档；
- 设置；
- 打包运行。

每个阶段都扩展 SampleVN。它讲什么故事不重要，重要的是**用引擎的真实工作流做出来**。

## 9. 近期 Backlog（R1/R2）

- [x] `Timestep` / delta time，修改 `Layer::OnUpdate` 签名。
- [x] `Texture2D` + `stb_image`。
- [x] `Renderer2D` + 正交相机 + 透视相机。
- [x] 虚拟分辨率 + letterbox。
- [x] `AssetManager` + `assets/` 目录规范。
- [ ] F1 切换 ImGui 调试面板，移除常驻 demo。
- [x] SampleVN：背景 + 立绘。
- [x] SampleVN：中文对白。
- [x] R1.2a：FreeType、字体加载、UTF-8、单行文本。
- [x] R1.2b：中文换行、对话框、文本批处理。
- [x] R2a：EnTT ECS、Transform/SpriteRenderer/Camera/Text 组件、层级、场景 JSON。
- [ ] R2b：项目文件、资源数据库、GUID 引用。

## 10. 非目标与反模式

### 非目标（v1.0 之前）

- 3D；
- Vulkan/DirectX/多渲染后端；
- 跨平台；
- 网络/多人；
- 自研 archetype ECS（R2a 使用 EnTT）；
- 可视化脚本；
- 插件市场；
- 完整 Unity 式编辑器。

### 反模式

- 先做通用编辑器，再做运行时；
- 没有场景/序列化就做编辑器面板；
- 在命令集稳定前设计自定义脚本语言；
- 为假想的游戏类型过度抽象；
- 过早优化渲染性能；
- 没有 SampleVN，闭门造引擎；
- 把 VN 逻辑写进渲染器/平台层。

## 11. 待定决策

- [ ] “在引擎里制作”的深度：拖拽 + 属性面板 / 节点图 / 完整 Unity 式编辑器？
- [ ] 通用范围：只做 2D，还是未来考虑 3D？
- [ ] Runtime 与 Editor 的优先级：先 R1/R2 再 R3（推荐），还是先做编辑器外壳？
- [ ] 游戏逻辑脚本：C++ 组件 / Lua / C# / 可视化脚本？
- [ ] 项目文件命名与格式：`project.json` + `*.scene.json` 是否合适？
- [ ] 目标 VN 复杂度：线性短篇 / 多分支长篇 / 配音 / 动态立绘 / 视频？
- [ ] 编辑器 UI 是否长期使用 ImGui，还是后期自绘？

## 12. 维护方式

- 每完成一个阶段，更新“当前阶段”和对应验收项；
- 重大架构决定记录到“待定决策”，确定后移到设计说明；
- 每个阶段结束都用 SampleVN 做一次真实验证；
- 不在 v1.0 之前扩大“通用化”范围。

## 13. 变更记录

| 日期 | 版本 | 内容 |
| --- | --- | --- |
| 2026-12-13 | v0.1 | 初始路线图：通用 2D 引擎 + 编辑器，VN 作为首个 vertical slice |
| 2026-12-13 | v0.2 | 完成 R1.1a：Timestep、Texture2D + stb_image、全屏纹理示例 |
| 2026-12-13 | v0.3 | 完成 R1.1b：GLM、正交/透视相机、Renderer2D、letterbox、AssetManager |
| 2026-12-13 | v0.4 | 完成 R1.2a：FreeType、UTF-8、Font/FontAtlas、单行文本绘制 |
| 2026-12-13 | v0.5 | 完成 R1.2b：TextLayout、自动换行、对话框、文本批处理 |
| 2026-12-13 | v0.6 | 移除引擎层逐字显示；表现层效果归用户代码，引擎只负责布局与绘制 |
| 2026-12-13 | v0.7 | 完成 R2a：EnTT 纯 ECS、组件、父子层级、SceneRenderer、场景 JSON 序列化 |
